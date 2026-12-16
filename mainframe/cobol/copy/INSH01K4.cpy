      * ==================================================================
      * COPYBOOK : INSH01K4 - APAC HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH01K4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSH-SURVEYOR-REF          PIC X(12).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-SETTLEMENT-DATE       PIC 9(8).
           05  INSH-SETTLEMENT-DATE-R REDEFINES INSH-SETTLEMENT-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-CREATED-TS            PIC X(26).
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-BROKER-REF            PIC X(14).
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-CREATED-BY            PIC X(12).
           05  INSH-FILLER          PIC X(20).
