# Amer1Storage Invoice

The nightly batch picks up open amer1storage invoice records and carries them into the bordereau extract.
The amer1storage invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 10 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
