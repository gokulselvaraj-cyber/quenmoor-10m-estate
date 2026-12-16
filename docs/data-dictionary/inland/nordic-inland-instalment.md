# Nordic Inland Instalment

The nightly batch picks up open nordic inland instalment records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic inland instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 16 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| created by | str | 12 |

Owner: Reinsurance team.
