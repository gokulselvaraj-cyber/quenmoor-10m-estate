# Apac1Fleet Reserve

Finance reconciles the apac1fleet reserve totals against the ledger at the end of each period.
Every change to a apac1fleet reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| fleet ref | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Underwriting team.
