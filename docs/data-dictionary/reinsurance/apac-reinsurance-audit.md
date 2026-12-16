# Apac Reinsurance Audit

The apac reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open apac reinsurance audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| line count | int | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| lien flag | bool | 1 |
| cargo class | code | 4 |

Owner: Claims team.
