      * ==================================================================
      * COPYBOOK : DEPI06YX - NORDIC1INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI06YX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPI-CONTACT-EMAIL         PIC X(80).
           05  DEPI-QUANTITY              PIC S9(9) COMP.
           05  DEPI-BROKER-REF            PIC X(14).
           05  DEPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPI-CURRENCY-CODE         PIC X(3).
           05  DEPI-LIEN-FLAG             PIC X.
           05  DEPI-PERIL-CODE            PIC X(4).
           05  DEPI-APPROVED-FLAG         PIC X.
           05  DEPI-FILLER          PIC X(25).
