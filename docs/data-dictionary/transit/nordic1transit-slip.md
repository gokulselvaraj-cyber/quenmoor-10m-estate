# Nordic1Transit Slip

Every change to a nordic1transit slip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1transit slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| country code | code | 2 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Underwriting team.
