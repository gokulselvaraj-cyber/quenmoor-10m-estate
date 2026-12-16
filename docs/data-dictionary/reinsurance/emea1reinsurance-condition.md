# Emea1Reinsurance Condition

The emea1reinsurance condition is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea1reinsurance condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 16 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| effective date | date | 8 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.
