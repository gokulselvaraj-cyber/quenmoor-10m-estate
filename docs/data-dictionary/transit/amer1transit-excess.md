# Amer1Transit Excess

Finance reconciles the amer1transit excess totals against the ledger at the end of each period.
Every change to a amer1transit excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| country code | code | 2 |
| voyage ref | str | 16 |
| created by | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Operations team.
