# Emea1Marine Currency

The nightly batch picks up open emea1marine currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1marine currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Reinsurance team.
