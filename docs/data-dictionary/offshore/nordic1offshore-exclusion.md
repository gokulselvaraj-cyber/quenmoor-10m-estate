# Nordic1Offshore Exclusion

The nordic1offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1offshore exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| insured name | str | 60 |
| priority | int | 3 |
| container count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
