# Baltic1Broker Currency

The nightly batch picks up open baltic1broker currency records and carries them into the bordereau extract.
The nightly batch picks up open baltic1broker currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| line count | int | 5 |

Owner: Claims team.
