<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-limit-list: emea broker limit for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Limit" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-limit">
  <h1>Emea Broker Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Broker ref</th>
      <th>Vessel name</th>
      <th>Container count</th>
      <th>Treaty ref</th>
      <th>Status code</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaBrokerLimit.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-limit.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerLimit.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-limit.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaBrokerLimit.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaBrokerLimit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-limit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaBrokerLimit.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaBrokerLimit.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-limit.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="limitNo">Limit no</label>
    <input type="text" id="limitNo" name="limitNo" value="${fn:escapeXml(emeaBrokerLimit.limitNo)}" />
    <span class="hint"><fmt:message key="hint.limit-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaBrokerLimit.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaBrokerLimit.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-limit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerLimit.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-limit.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaBrokerLimit.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerLimit.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerLimit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerLimit.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-limit.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerLimit.brokerRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerLimit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerLimit.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerLimit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaBrokerLimit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaBrokerLimit.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-limit.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaBrokerLimit.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaBrokerLimit.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-limit.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaBrokerLimit.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerLimit.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
