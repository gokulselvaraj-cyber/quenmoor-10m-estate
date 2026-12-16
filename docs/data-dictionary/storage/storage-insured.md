# Storage Insured

The storage insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open storage insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| container count | int | 5 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| country code | code | 2 |
| lien flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
