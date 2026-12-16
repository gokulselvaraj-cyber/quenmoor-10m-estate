# Emea2Hull Surveyor

Underwriting authority limits apply to the emea2hull surveyor; amounts above the limit go to a referral queue.
Every change to a emea2hull surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| voyage ref | str | 16 |
| country code | code | 2 |
| gross amount | dec | 15 |
| priority | int | 3 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Claims team.
