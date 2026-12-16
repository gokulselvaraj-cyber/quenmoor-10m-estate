# Emea Marine Premium

The emea marine premium is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea marine premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| effective date | date | 8 |
| container count | int | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
