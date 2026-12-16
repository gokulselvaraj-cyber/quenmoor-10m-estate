# Apac Storage Condition

The nightly batch picks up open apac storage condition records and carries them into the bordereau extract.
The nightly batch picks up open apac storage condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| insured name | str | 60 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Claims team.
