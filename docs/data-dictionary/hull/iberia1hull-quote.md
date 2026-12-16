# Iberia1Hull Quote

The nightly batch picks up open iberia1hull quote records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1hull quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| rate pct | dec | 7 |
| priority | int | 3 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
