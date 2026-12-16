# Levant2Cargo Rate

The levant2cargo rate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2cargo rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 16 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| vessel name | str | 40 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Reinsurance team.
