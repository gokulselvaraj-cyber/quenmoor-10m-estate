# Baltic1Broker Voyage

Underwriting authority limits apply to the baltic1broker voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1broker voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
