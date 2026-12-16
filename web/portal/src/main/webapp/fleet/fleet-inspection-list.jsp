<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-inspection-list: fleet inspection after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Inspection" />
</jsp:include>
<div class="qnm-page qnm-fleet-inspection">
  <h1>Fleet Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Fleet ref</th>
      <th>Container count</th>
      <th>Rate pct</th>
      <th>Voyage ref</th>
      <th>Net amount</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetInspection.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetInspection.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${fleetInspection.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetInspection.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetInspection.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-inspection.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-inspection.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-inspection.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetInspection.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${fleetInspection.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetInspection.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${fleetInspection.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.netAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetInspection.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetInspection.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${fleetInspection.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetInspection.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetInspection.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetInspection.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetInspection.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetInspection.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetInspection.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-inspection.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.netAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(fleetInspection.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${fleetInspection.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
