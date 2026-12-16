# Gulf1Inland Incident

Underwriting authority limits apply to the gulf1inland incident; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1inland incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| sum insured | dec | 15 |

Owner: Operations team.
