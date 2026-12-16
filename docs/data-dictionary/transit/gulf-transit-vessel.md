# Gulf Transit Vessel

The nightly batch picks up open gulf transit vessel records and carries them into the bordereau extract.
Every change to a gulf transit vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| transit ref | str | 16 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
