# Baltic1Inland Hold

Every change to a baltic1inland hold is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1inland hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| created by | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Claims team.
