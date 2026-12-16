# Baltic Offshore Insured

Underwriting authority limits apply to the baltic offshore insured; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic offshore insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 10 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| net amount | dec | 15 |
| contact email | str | 80 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| priority | int | 3 |

Owner: Finance team.
