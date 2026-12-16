# Baltic Fleet Exposure

Every change to a baltic fleet exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic fleet exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| line count | int | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Finance team.
