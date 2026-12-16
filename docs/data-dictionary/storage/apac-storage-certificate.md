# Apac Storage Certificate

Finance reconciles the apac storage certificate totals against the ledger at the end of each period.
The nightly batch picks up open apac storage certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Claims team.
