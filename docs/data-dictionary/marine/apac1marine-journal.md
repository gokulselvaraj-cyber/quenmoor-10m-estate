# Apac1Marine Journal

The nightly batch picks up open apac1marine journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1marine journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 12 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| rate pct | dec | 7 |

Owner: Operations team.
