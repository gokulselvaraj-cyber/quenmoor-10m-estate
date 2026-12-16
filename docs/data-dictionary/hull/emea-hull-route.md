# Emea Hull Route

The nightly batch picks up open emea hull route records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea hull route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| container count | int | 5 |
| remarks | str | 120 |
| country code | code | 2 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| line count | int | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| contact email | str | 80 |

Owner: Operations team.
