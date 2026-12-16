# Hull Warranty

The hull warranty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open hull warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |
| priority | int | 3 |
| container count | int | 5 |
| insured name | str | 60 |
| vessel name | str | 40 |
| remarks | str | 120 |
| contact email | str | 80 |

Owner: Underwriting team.
