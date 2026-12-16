# Nordic1Hull Exclusion

The nordic1hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1hull exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| effective date | date | 8 |

Owner: Claims team.
