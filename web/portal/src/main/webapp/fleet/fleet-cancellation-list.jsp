<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-cancellation-list: fleet cancellation ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Cancellation" />
</jsp:include>
<div class="qnm-page qnm-fleet-cancellation">
  <h1>Fleet Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Fleet ref</th>
      <th>Status code</th>
      <th>Tax amount</th>
      <th>Broker ref</th>
      <th>Net amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetCancellation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCancellation.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCancellation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCancellation.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCancellation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetCancellation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetCancellation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${fleetCancellation.cancellationNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCancellation.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-cancellation.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCancellation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-cancellation.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCancellation.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCancellation.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCancellation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetCancellation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCancellation.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCancellation.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCancellation.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-cancellation.currency-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
