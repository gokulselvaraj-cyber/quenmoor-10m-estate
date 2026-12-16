<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-policy-search: offshore policy for sanction screening --%>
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
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshorePolicy.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshorePolicy.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePolicy.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(offshorePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:if test="${offshorePolicy.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshorePolicy.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(offshorePolicy.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="policyNo">Policy no</label>
    <input type="text" id="policyNo" name="policyNo" value="${fn:escapeXml(offshorePolicy.policyNo)}" />
    <span class="hint"><fmt:message key="hint.policy-no" /></span>
  </div>
  <c:if test="${offshorePolicy.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePolicy.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePolicy.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshorePolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${offshorePolicy.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.policyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-policy.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePolicy.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePolicy.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePolicy.remarks == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePolicy.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePolicy.offshoreRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePolicy.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshorePolicy.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(offshorePolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePolicy.approvedFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(offshorePolicy.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${offshorePolicy.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshorePolicy.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshorePolicy.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-policy.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshorePolicy.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshorePolicy.policyNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshorePolicy.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-policy.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshorePolicy.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshorePolicy.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshorePolicy.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
