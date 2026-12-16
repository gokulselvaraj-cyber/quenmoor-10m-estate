<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-inspection-summary: liability inspection after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Inspection" />
</jsp:include>
<div class="qnm-page qnm-liability-inspection">
  <h1>Liability Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Liability ref</th>
      <th>Net amount</th>
      <th>Country code</th>
      <th>Currency code</th>
      <th>Updated ts</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityInspection.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInspection.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityInspection.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityInspection.reserveAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityInspection.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityInspection.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInspection.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-inspection.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-inspection.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInspection.surveyorRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityInspection.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityInspection.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-inspection.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInspection.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInspection.inspectionNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-inspection.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInspection.inspectionNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInspection.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-inspection.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInspection.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityInspection.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-inspection.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityInspection.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-inspection.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityInspection.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityInspection.cargoClass}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
