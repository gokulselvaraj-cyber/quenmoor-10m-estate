<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-ledger-summary: broker ledger so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Ledger" />
</jsp:include>
<div class="qnm-page qnm-broker-ledger">
  <h1>Broker Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Broker ref</th>
      <th>Net amount</th>
      <th>Quantity</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerLedger.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.ledgerNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-ledger.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-ledger.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerLedger.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerLedger.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-ledger.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerLedger.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(brokerLedger.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(brokerLedger.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${brokerLedger.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-ledger.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
