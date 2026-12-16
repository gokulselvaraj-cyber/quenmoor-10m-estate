# Emea1Broker Journal

The emea1broker journal is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1broker journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |

Owner: Claims team.
