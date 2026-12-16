      * ==================================================================
      * COPYBOOK : INSH01L3 - APAC HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH01L3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-BROKER-REF            PIC X(14).
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-REMARKS               PIC X(120).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-SURVEYOR-REF          PIC X(12).
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-FILLER          PIC X(31).
