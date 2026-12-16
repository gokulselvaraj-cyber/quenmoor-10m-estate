# Liability Inspection

Finance reconciles the liability inspection totals against the ledger at the end of each period.
Every change to a liability inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
