# Amer1Offshore Certificate

Finance reconciles the amer1offshore certificate totals against the ledger at the end of each period.
The nightly batch picks up open amer1offshore certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 12 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
