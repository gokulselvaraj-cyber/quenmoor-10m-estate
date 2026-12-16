<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-slip-detail: broker slip before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Slip" />
</jsp:include>
<div class="qnm-page qnm-broker-slip">
  <h1>Broker Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Broker ref</th>
      <th>Port of loading</th>
      <th>Deductible amount</th>
      <th>Reserve amount</th>
      <th>Peril code</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerSlip.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-slip.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSlip.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-slip.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSlip.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-slip.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerSlip.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-slip.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerSlip.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerSlip.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerSlip.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-slip.voyage-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
