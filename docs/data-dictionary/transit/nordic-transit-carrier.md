# Nordic Transit Carrier

The nightly batch picks up open nordic transit carrier records and carries them into the bordereau extract.
The nightly batch picks up open nordic transit carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 10 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| country code | code | 2 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| status code | code | 3 |
| container count | int | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
