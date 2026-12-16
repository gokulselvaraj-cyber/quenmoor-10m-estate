# Emea2Liability Hold

The nightly batch picks up open emea2liability hold records and carries them into the bordereau extract.
The nightly batch picks up open emea2liability hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| settlement date | date | 8 |

Owner: Underwriting team.
