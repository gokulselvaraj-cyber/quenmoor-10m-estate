# Baltic1Transit Salvage

Underwriting authority limits apply to the baltic1transit salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1transit salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 12 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |

Owner: Operations team.
