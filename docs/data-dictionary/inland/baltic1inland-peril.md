# Baltic1Inland Peril

Underwriting authority limits apply to the baltic1inland peril; amounts above the limit go to a referral queue.
Every change to a baltic1inland peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 16 |
| insured name | str | 60 |
| currency code | code | 3 |
| broker ref | str | 14 |
| created by | str | 12 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Claims team.
