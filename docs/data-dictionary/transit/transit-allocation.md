# Transit Allocation

The nightly batch picks up open transit allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the transit allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| country code | code | 2 |

Owner: Claims team.
