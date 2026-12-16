# Levant2Storage Bordereau

The nightly batch picks up open levant2storage bordereau records and carries them into the bordereau extract.
The levant2storage bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Underwriting team.
