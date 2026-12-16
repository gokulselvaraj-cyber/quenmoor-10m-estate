# Amer1Hull Renewal

The nightly batch picks up open amer1hull renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1hull renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
