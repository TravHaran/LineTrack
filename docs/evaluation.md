# Evaluation protocol

## Reproduce before comparing

Use [the 2013 paper](https://www.cs.usask.ca/~croy/papers/2013/LHDiffFullPaper-preprint.pdf) and the [author’s CLI description](https://asaduzzamanparvez.wordpress.com/research/). Record preprocessing, diff choices, context construction, hash features, shortlist size, similarity metrics, weights, threshold, tie resolution and split handling. Section III.D and the CLI page disagree about which input receives cosine versus Levenshtein. Verify the settings against the original build before claiming replication.

Call the C++ port a reimplementation until its predictions have been compared with the authors’ output on identical inputs. The course development set differs from the corrected 232-line Eclipse sample described in the paper.

## Data

For custom datasets put a labels.tsv next to the source files. Follow the sample header and use simple file names and pair IDs without spaces or commas. Mark checked labels with 1 and unchecked with 0 consistently for each pair. Use one row per labeled source and one destination per row. In the Eclipse import, version 1 is compared directly to every later version. Different pairs may share an original file.

Many-to-one merges are valid. A single target cannot encode a one-to-many split. Evaluate such splits separately with set-valued ground truth. Unlabeled lines do not contribute to accuracy.

## Metrics

| Field | Meaning |
| --- | --- |
| correct | Exact destination or correctly predicted deletion |
| change | Wrong positive destination for a surviving line |
| spurious | A deleted line was mapped to a destination |
| eliminate | A surviving line was marked deleted |
| abstain | No decision, counted as incorrect |
| wins / losses | Only this tracker / only the first tracker got the label right |

Accuracy is correct predictions divided by all selected labels. Paired wins minus losses must equal the difference in correct counts. Run time measures the tracker call only. For speed claims use Release builds, warm up, alternate execution order, repeat and report variability.

## Record each experiment

Keep notes with the run directory. Record the question, Git commit, compiler and build flags, dataset revision, command, configuration, seed if applicable, score differences and representative failures. Keep the Eclipse set for development. Freeze the method before evaluating on independently labeled projects. Avoid treating correlated lines from one file as independent observations.
