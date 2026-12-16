# Emea1Reinsurance Depot

Underwriting authority limits apply to the emea1reinsurance depot; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1reinsurance depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 16 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| expiry date | date | 8 |
| quantity | int | 9 |
| container count | int | 5 |
| treaty ref | str | 12 |
| net amount | dec | 15 |

Owner: Finance team.
