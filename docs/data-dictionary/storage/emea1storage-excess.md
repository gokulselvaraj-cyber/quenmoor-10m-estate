# Emea1Storage Excess

The nightly batch picks up open emea1storage excess records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1storage excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| status code | code | 3 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
