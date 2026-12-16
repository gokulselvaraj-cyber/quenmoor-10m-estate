# Gulf1Hull Accumulation

The nightly batch picks up open gulf1hull accumulation records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1hull accumulation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| cargo class | code | 4 |
| contact email | str | 80 |
| created by | str | 12 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| peril code | code | 4 |
| line count | int | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
