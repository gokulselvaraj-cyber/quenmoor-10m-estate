      * ==================================================================
      * COPYBOOK : CLAH00WI - EMEA HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH00WI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(10).
           05  CLAH-CURRENCY-CODE         PIC X(3).
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-CONTACT-EMAIL         PIC X(80).
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-PORT-OF-LOADING       PIC X(5).
           05  CLAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-FILLER          PIC X(34).
