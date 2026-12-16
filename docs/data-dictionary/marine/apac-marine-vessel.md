# Apac Marine Vessel

Underwriting authority limits apply to the apac marine vessel; amounts above the limit go to a referral queue.
The nightly batch picks up open apac marine vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Operations team.
