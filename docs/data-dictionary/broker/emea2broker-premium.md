# Emea2Broker Premium

Underwriting authority limits apply to the emea2broker premium; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2broker premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Underwriting team.
