<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-tariff-detail: transit tariff once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Tariff" />
</jsp:include>
<div class="qnm-page qnm-transit-tariff">
  <h1>Transit Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Transit ref</th>
      <th>Approved flag</th>
      <th>Country code</th>
      <th>Expiry date</th>
      <th>Line count</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitTariff.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.quantity == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitTariff.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitTariff.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${transitTariff.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-tariff.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.transitRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitTariff.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitTariff.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-tariff.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitTariff.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitTariff.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitTariff.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-tariff.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitTariff.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-tariff.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
