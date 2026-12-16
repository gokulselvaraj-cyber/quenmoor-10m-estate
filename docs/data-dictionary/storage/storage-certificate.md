# Storage Certificate

The nightly batch picks up open storage certificate records and carries them into the bordereau extract.
Underwriting authority limits apply to the storage certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 10 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| currency code | code | 3 |

Owner: Reinsurance team.
