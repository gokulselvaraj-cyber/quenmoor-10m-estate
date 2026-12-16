<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-referral-summary: project referral so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Referral" />
</jsp:include>
<div class="qnm-page qnm-project-referral">
  <h1>Project Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Project ref</th>
      <th>Surveyor ref</th>
      <th>Treaty ref</th>
      <th>Port of loading</th>
      <th>Created by</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectReferral.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReferral.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReferral.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReferral.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(projectReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReferral.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReferral.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(projectReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${projectReferral.referralNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.referral-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectReferral.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-referral.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectReferral.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReferral.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectReferral.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectReferral.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${projectReferral.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-referral.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectReferral.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-referral.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectReferral.referralNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.referralNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReferral.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectReferral.referralNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.referral-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectReferral.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectReferral.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReferral.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectReferral.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-referral.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectReferral.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${projectReferral.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(projectReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReferral.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectReferral.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${projectReferral.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-referral.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${projectReferral.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectReferral.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectReferral.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${projectReferral.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-referral.port-of-loading.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
