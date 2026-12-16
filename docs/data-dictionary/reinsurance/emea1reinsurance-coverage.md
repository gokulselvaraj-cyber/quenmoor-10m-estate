# Emea1Reinsurance Coverage

Underwriting authority limits apply to the emea1reinsurance coverage; amounts above the limit go to a referral queue.
Every change to a emea1reinsurance coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| container count | int | 5 |
| line count | int | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
