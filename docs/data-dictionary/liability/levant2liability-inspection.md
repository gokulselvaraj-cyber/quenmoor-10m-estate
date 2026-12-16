# Levant2Liability Inspection

Finance reconciles the levant2liability inspection totals against the ledger at the end of each period.
Every change to a levant2liability inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |

Owner: Claims team.
