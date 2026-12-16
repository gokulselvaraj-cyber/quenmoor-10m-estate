# Apac Broker Certificate

Underwriting authority limits apply to the apac broker certificate; amounts above the limit go to a referral queue.
The nightly batch picks up open apac broker certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
