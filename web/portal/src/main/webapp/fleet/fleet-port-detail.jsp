<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-port-detail: fleet port once the treaty year rolls over --%>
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
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetPort.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(fleetPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetPort.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetPort.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-port.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetPort.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${fleetPort.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-port.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPort.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetPort.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPort.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPort.perilCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPort.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPort.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPort.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-port.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-port.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetPort.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetPort.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${fleetPort.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-port.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetPort.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetPort.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPort.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPort.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(fleetPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
