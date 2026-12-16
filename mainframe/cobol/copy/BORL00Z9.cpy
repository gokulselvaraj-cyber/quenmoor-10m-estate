      * ==================================================================
      * COPYBOOK : BORL00Z9 - EMEA LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL00Z9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(16).
           05  BORL-STATUS-CODE           PIC X(3).
           05  BORL-PORT-OF-DISCHARGE     PIC X(5).
           05  BORL-PRIORITY              PIC S9(9) COMP.
           05  BORL-TREATY-REF            PIC X(12).
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-CONTACT-EMAIL         PIC X(80).
           05  BORL-LIEN-FLAG             PIC X.
           05  BORL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORL-SURVEYOR-REF          PIC X(12).
           05  BORL-FILLER          PIC X(37).
