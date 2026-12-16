# Emea1Marine Warranty

Finance reconciles the emea1marine warranty totals against the ledger at the end of each period.
Every change to a emea1marine warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |

Owner: Reinsurance team.
