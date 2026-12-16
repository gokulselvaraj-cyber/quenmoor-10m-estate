# Emea2Inland Claim

Every change to a emea2inland claim is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2inland claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Underwriting team.
