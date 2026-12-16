# Baltic1Offshore Salvage

Underwriting authority limits apply to the baltic1offshore salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1offshore salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| created by | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| net amount | dec | 15 |
| currency code | code | 3 |

Owner: Reinsurance team.
