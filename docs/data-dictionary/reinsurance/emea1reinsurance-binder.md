# Emea1Reinsurance Binder

Every change to a emea1reinsurance binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1reinsurance binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| lien flag | bool | 1 |

Owner: Claims team.
