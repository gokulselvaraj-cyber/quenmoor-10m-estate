# Emea Marine Depot

The emea marine depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea marine depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| container count | int | 5 |
| status code | code | 3 |

Owner: Reinsurance team.
