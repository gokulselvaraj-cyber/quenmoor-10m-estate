# Levant2Liability Limit

The nightly batch picks up open levant2liability limit records and carries them into the bordereau extract.
Every change to a levant2liability limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| container count | int | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
