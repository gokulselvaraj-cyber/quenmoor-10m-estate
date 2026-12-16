# Apac Transit Endorsement

Every change to a apac transit endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac transit endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| status code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Claims team.
