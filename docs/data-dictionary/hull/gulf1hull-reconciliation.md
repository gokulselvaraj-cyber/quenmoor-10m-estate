# Gulf1Hull Reconciliation

Underwriting authority limits apply to the gulf1hull reconciliation; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1hull reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| hull ref | str | 12 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Finance team.
