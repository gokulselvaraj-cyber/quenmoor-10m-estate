<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-vessel-summary: fleet vessel once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Vessel" />
</jsp:include>
<div class="qnm-page qnm-fleet-vessel">
  <h1>Fleet Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Fleet ref</th>
      <th>Effective date</th>
      <th>Sum insured</th>
      <th>Insured name</th>
      <th>Gross weight kg</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetVessel.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVessel.vesselNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.vesselNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${fleetVessel.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVessel.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVessel.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVessel.vesselNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-vessel.vessel-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.insuredName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVessel.fleetRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVessel.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${fleetVessel.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-vessel.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.fleetRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVessel.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(fleetVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetVessel.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetVessel.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-vessel.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetVessel.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVessel.approvedFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVessel.effectiveDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-vessel.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetVessel.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetVessel.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${fleetVessel.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetVessel.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${fleetVessel.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVessel.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.fleetRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.fleet-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
