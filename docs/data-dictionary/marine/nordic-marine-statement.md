# Nordic Marine Statement

The nightly batch picks up open nordic marine statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic marine statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| status code | code | 3 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Underwriting team.
