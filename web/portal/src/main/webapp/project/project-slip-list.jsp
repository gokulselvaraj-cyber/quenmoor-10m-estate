<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-slip-list: project slip for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Slip" />
</jsp:include>
<div class="qnm-page qnm-project-slip">
  <h1>Project Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Project ref</th>
      <th>Currency code</th>
      <th>Net amount</th>
      <th>Container count</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectSlip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(projectSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${projectSlip.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSlip.netAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSlip.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSlip.brokerRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSlip.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectSlip.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${projectSlip.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(projectSlip.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${projectSlip.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSlip.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectSlip.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectSlip.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-slip.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectSlip.slipNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectSlip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(projectSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${projectSlip.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectSlip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectSlip.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.slipNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-slip.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${projectSlip.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-slip.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(projectSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(projectSlip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
