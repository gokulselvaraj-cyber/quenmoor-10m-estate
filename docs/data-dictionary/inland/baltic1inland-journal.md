# Baltic1Inland Journal

The nightly batch picks up open baltic1inland journal records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1inland journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| inland ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| remarks | str | 120 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Finance team.
