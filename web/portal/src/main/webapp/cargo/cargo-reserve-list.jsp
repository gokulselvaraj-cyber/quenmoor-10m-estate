<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-reserve-list: cargo reserve so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Reserve" />
</jsp:include>
<div class="qnm-page qnm-cargo-reserve">
  <h1>Cargo Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Cargo ref</th>
      <th>Approved flag</th>
      <th>Deductible amount</th>
      <th>Broker ref</th>
      <th>Rate pct</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(cargoReserve.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${cargoReserve.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reserve.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReserve.reserveNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReserve.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reserve.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoReserve.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoReserve.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReserve.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReserve.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reserve.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReserve.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reserve.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoReserve.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReserve.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoReserve.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoReserve.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoReserve.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-reserve.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReserve.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(cargoReserve.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${cargoReserve.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reserve.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoReserve.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${cargoReserve.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-reserve.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoReserve.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-reserve.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoReserve.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
