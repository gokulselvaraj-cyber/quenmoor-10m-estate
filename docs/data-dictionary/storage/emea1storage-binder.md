# Emea1Storage Binder

The nightly batch picks up open emea1storage binder records and carries them into the bordereau extract.
The emea1storage binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 10 |
| contact email | str | 80 |
| remarks | str | 120 |
| container count | int | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Reinsurance team.
