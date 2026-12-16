      * ==================================================================
      * COPYBOOK : STAL060L - APAC1LIABILITY STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAL060L.
           05  STAL-REC-TYPE        PIC X(2).
           05  STAL-STATEMENT-NO          PIC X(12).
           05  STAL-LIABILITY-REF         PIC X(12).
           05  STAL-CONTACT-EMAIL         PIC X(80).
           05  STAL-CANCELLED-FLAG        PIC X.
           05  STAL-CURRENCY-CODE         PIC X(3).
           05  STAL-EXPIRY-DATE           PIC 9(8).
           05  STAL-EXPIRY-DATE-R REDEFINES STAL-EXPIRY-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-QUANTITY              PIC S9(9) COMP.
           05  STAL-CREATED-BY            PIC X(12).
           05  STAL-LIEN-FLAG             PIC X.
           05  STAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAL-BROKER-REF            PIC X(14).
           05  STAL-FILLER          PIC X(37).
