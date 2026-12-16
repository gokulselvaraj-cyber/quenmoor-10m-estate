# Emea1Cargo Quote

Underwriting authority limits apply to the emea1cargo quote; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1cargo quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| status code | code | 3 |
| created by | str | 12 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Claims team.
