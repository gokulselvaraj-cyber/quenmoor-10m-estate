# Iberia Transit Bordereau

Underwriting authority limits apply to the iberia transit bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia transit bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 10 |
| line count | int | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Claims team.
