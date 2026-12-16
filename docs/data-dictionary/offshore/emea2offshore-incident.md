# Emea2Offshore Incident

Finance reconciles the emea2offshore incident totals against the ledger at the end of each period.
Every change to a emea2offshore incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| priority | int | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
