# Gulf1Cargo Inspection

The nightly batch picks up open gulf1cargo inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1cargo inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |

Owner: Finance team.
