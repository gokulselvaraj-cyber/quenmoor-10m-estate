# Amer Transit Journal

Underwriting authority limits apply to the amer transit journal; amounts above the limit go to a referral queue.
Every change to a amer transit journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Finance team.
