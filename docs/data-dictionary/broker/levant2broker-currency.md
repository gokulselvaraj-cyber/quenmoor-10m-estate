# Levant2Broker Currency

The nightly batch picks up open levant2broker currency records and carries them into the bordereau extract.
The levant2broker currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| created by | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| line count | int | 5 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| priority | int | 3 |

Owner: Claims team.
