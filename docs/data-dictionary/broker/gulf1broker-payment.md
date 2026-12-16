# Gulf1Broker Payment

The nightly batch picks up open gulf1broker payment records and carries them into the bordereau extract.
Every change to a gulf1broker payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| container count | int | 5 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
