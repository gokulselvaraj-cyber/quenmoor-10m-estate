# Levant2Hull Certificate

Every change to a levant2hull certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2hull certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| priority | int | 3 |
| line count | int | 5 |
| country code | code | 2 |
| status code | code | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |

Owner: Claims team.
