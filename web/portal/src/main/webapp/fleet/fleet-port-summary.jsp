<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-port-summary: fleet port for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Port" />
</jsp:include>
<div class="qnm-page qnm-fleet-port">
  <h1>Fleet Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Fleet ref</th>
      <th>Contact email</th>
      <th>Expiry date</th>
      <th>Peril code</th>
      <th>Voyage ref</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetPort.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPort.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPort.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-port.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-port.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-port.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-port.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-port.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-port.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-port.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetPort.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPort.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPort.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-port.fleet-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
