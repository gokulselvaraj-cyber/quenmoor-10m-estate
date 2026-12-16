# Emea2Storage Clause

The emea2storage clause is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2storage clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 12 |
| contact email | str | 80 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| status code | code | 3 |

Owner: Reinsurance team.
