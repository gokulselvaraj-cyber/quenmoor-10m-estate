<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-adjuster-list: emea project adjuster when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Adjuster" />
</jsp:include>
<div class="qnm-page qnm-emea-project-adjuster">
  <h1>Emea Project Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Project ref</th>
      <th>Gross weight kg</th>
      <th>Voyage ref</th>
      <th>Updated ts</th>
      <th>Contact email</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectAdjuster.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-adjuster.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaProjectAdjuster.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectAdjuster.projectRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectAdjuster.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaProjectAdjuster.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaProjectAdjuster.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAdjuster.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-adjuster.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAdjuster.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-adjuster.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAdjuster.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-adjuster.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAdjuster.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-adjuster.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaProjectAdjuster.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaProjectAdjuster.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaProjectAdjuster.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaProjectAdjuster.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaProjectAdjuster.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaProjectAdjuster.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-adjuster.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAdjuster.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-adjuster.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
