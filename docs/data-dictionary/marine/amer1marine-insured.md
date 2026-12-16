# Amer1Marine Insured

The amer1marine insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1marine insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| created by | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Underwriting team.
