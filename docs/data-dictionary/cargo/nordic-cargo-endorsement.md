# Nordic Cargo Endorsement

The nightly batch picks up open nordic cargo endorsement records and carries them into the bordereau extract.
The nordic cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| cargo class | code | 4 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Operations team.
