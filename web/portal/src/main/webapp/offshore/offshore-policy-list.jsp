<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-policy-list: offshore policy after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Policy" />
</jsp:include>
<div class="qnm-page qnm-offshore-policy">
  <h1>Offshore Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Offshore ref</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
      <th>Container count</th>
      <th>Peril code</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshorePolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(offshorePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:if test="${offshorePolicy.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshorePolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${offshorePolicy.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshorePolicy.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshorePolicy.policyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.policyNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.policy-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshorePolicy.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshorePolicy.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshorePolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${offshorePolicy.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshorePolicy.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshorePolicy.policyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePolicy.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshorePolicy.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshorePolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${offshorePolicy.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshorePolicy.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(offshorePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshorePolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${offshorePolicy.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshorePolicy.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshorePolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${offshorePolicy.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(offshorePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePolicy.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.containerCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
