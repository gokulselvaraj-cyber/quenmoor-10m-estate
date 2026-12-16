# Baltic Transit Incident

Underwriting authority limits apply to the baltic transit incident; amounts above the limit go to a referral queue.
Every change to a baltic transit incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 10 |
| currency code | code | 3 |
| peril code | code | 4 |
| line count | int | 5 |
| status code | code | 3 |
| effective date | date | 8 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| country code | code | 2 |
| updated ts | ts | 26 |

Owner: Claims team.
