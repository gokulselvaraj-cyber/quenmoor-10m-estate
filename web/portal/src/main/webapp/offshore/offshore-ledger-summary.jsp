<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-ledger-summary: offshore ledger so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Ledger" />
</jsp:include>
<div class="qnm-page qnm-offshore-ledger">
  <h1>Offshore Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Offshore ref</th>
      <th>Lien flag</th>
      <th>Deductible amount</th>
      <th>Reserve amount</th>
      <th>Cargo class</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${offshoreLedger.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLedger.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreLedger.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreLedger.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreLedger.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLedger.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLedger.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(offshoreLedger.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreLedger.offshoreRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLedger.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreLedger.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(offshoreLedger.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${offshoreLedger.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-ledger.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreLedger.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${offshoreLedger.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLedger.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-ledger.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreLedger.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-ledger.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreLedger.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreLedger.offshoreRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLedger.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreLedger.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreLedger.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreLedger.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreLedger.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
