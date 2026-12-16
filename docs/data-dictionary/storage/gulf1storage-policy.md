# Gulf1Storage Policy

The nightly batch picks up open gulf1storage policy records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1storage policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| vessel name | str | 40 |
| insured name | str | 60 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| port of discharge | str | 5 |

Owner: Claims team.
