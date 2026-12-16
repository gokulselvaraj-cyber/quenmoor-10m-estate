<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-port-edit: reinsurance port after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Port" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-port">
  <h1>Reinsurance Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Reinsurance ref</th>
      <th>Status code</th>
      <th>Reserve amount</th>
      <th>Sum insured</th>
      <th>Broker ref</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsurancePortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsurancePort.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-port.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(reinsurancePort.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePort.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePort.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePort.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-port.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePort.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-port.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${reinsurancePort.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-port.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePort.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePort.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsurancePort.portOfLoading == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePort.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePort.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-port.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsurancePort.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePort.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsurancePort.portNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(reinsurancePort.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsurancePort.expiryDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsurancePort.expiryDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
