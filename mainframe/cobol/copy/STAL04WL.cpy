      * ==================================================================
      * COPYBOOK : STAL04WL - LEVANT LIABILITY STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAL04WL.
           05  STAL-REC-TYPE        PIC X(2).
           05  STAL-STATEMENT-NO          PIC X(12).
           05  STAL-LIABILITY-REF         PIC X(16).
           05  STAL-APPROVED-FLAG         PIC X.
           05  STAL-EFFECTIVE-DATE        PIC 9(8).
           05  STAL-EFFECTIVE-DATE-R REDEFINES STAL-EFFECTIVE-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-CONTACT-EMAIL         PIC X(80).
           05  STAL-TREATY-REF            PIC X(12).
           05  STAL-INSURED-NAME          PIC X(60).
           05  STAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAL-CURRENCY-CODE         PIC X(3).
           05  STAL-PORT-OF-DISCHARGE     PIC X(5).
           05  STAL-VOYAGE-REF            PIC X(16).
           05  STAL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAL-LIEN-FLAG             PIC X.
           05  STAL-FILLER          PIC X(37).
