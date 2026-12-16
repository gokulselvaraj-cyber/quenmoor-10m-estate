# Amer Reinsurance Route

The nightly batch picks up open amer reinsurance route records and carries them into the bordereau extract.
The nightly batch picks up open amer reinsurance route records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
