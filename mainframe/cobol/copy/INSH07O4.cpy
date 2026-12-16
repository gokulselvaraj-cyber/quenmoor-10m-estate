      * ==================================================================
      * COPYBOOK : INSH07O4 - IBERIA1HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH07O4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-REMARKS               PIC X(120).
           05  INSH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSH-PORT-OF-LOADING       PIC X(5).
           05  INSH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-LIEN-FLAG             PIC X.
           05  INSH-CREATED-BY            PIC X(12).
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-FILLER          PIC X(20).
