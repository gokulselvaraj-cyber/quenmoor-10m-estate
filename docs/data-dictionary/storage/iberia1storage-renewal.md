# Iberia1Storage Renewal

The nightly batch picks up open iberia1storage renewal records and carries them into the bordereau extract.
The nightly batch picks up open iberia1storage renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
