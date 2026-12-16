# Emea1Offshore Coverage

The nightly batch picks up open emea1offshore coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1offshore coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| net amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
