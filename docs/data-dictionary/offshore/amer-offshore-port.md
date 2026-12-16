# Amer Offshore Port

Underwriting authority limits apply to the amer offshore port; amounts above the limit go to a referral queue.
The nightly batch picks up open amer offshore port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |

Owner: Claims team.
