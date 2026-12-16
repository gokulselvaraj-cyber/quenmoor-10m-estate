<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-vessel-search: fleet vessel ahead of the audit cut-off --%>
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
  <c:choose>
    <c:when test="${fleetVessel.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetVessel.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetVessel.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVessel.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(fleetVessel.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${fleetVessel.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(fleetVessel.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${fleetVessel.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-vessel.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(fleetVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:if test="${fleetVessel.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVessel.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetVessel.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetVessel.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(fleetVessel.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVessel.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVessel.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.approved-flag.notice" />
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
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetVessel.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${fleetVessel.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVessel.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVessel.sumInsured == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetVessel.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${fleetVessel.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-vessel.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetVessel.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${fleetVessel.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.insuredName == 'C'}">
      <span class="badge badge-ok">Referred</span>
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
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(fleetVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(fleetVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:if test="${fleetVessel.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-vessel.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVessel.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVessel.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
