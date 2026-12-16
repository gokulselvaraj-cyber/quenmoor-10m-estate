# Baltic Marine Retrocession

The nightly batch picks up open baltic marine retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic marine retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| marine ref | str | 12 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
