# Emea1Hull Exclusion

The emea1hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the emea1hull exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| remarks | str | 120 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
