<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-inspection-search: reinsurance inspection for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Inspection" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-inspection">
  <h1>Reinsurance Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Reinsurance ref</th>
      <th>Status code</th>
      <th>Voyage ref</th>
      <th>Approved flag</th>
      <th>Lien flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(reinsuranceInspection.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${reinsuranceInspection.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-inspection.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceInspection.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsuranceInspection.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-inspection.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInspection.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-inspection.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceInspection.effectiveDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInspection.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceInspection.lienFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInspection.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInspection.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-inspection.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceInspection.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceInspection.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceInspection.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInspection.inspectionNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceInspection.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-inspection.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
