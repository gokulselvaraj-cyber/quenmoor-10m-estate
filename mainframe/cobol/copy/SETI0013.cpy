      * ==================================================================
      * COPYBOOK : SETI0013 - INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI0013.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(12).
           05  SETI-CANCELLED-FLAG        PIC X.
           05  SETI-LIEN-FLAG             PIC X.
           05  SETI-EFFECTIVE-DATE        PIC 9(8).
           05  SETI-EFFECTIVE-DATE-R REDEFINES SETI-EFFECTIVE-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-CREATED-BY            PIC X(12).
           05  SETI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETI-VOYAGE-REF            PIC X(16).
           05  SETI-PRIORITY              PIC S9(9) COMP.
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-FILLER          PIC X(31).
