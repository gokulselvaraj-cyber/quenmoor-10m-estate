# Nordic1Storage Exclusion

The nightly batch picks up open nordic1storage exclusion records and carries them into the bordereau extract.
Finance reconciles the nordic1storage exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| storage ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Operations team.
