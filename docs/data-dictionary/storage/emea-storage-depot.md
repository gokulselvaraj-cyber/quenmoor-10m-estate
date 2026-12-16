# Emea Storage Depot

The emea storage depot is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea storage depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 10 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| peril code | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |

Owner: Underwriting team.
