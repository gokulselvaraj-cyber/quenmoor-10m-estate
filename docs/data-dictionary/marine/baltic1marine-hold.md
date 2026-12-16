# Baltic1Marine Hold

Every change to a baltic1marine hold is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1marine hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| peril code | code | 4 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| created by | str | 12 |

Owner: Underwriting team.
