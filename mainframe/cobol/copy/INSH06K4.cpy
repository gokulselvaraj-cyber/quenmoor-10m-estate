      * ==================================================================
      * COPYBOOK : INSH06K4 - AMER1HULL INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH06K4.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSTALMENT-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-LIEN-FLAG             PIC X.
           05  INSH-CURRENCY-CODE         PIC X(3).
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-PORT-OF-LOADING       PIC X(5).
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-BROKER-REF            PIC X(14).
           05  INSH-FILLER          PIC X(20).
