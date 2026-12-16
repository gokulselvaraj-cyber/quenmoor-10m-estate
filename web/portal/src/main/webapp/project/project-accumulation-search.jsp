<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-accumulation-search: project accumulation so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Accumulation" />
</jsp:include>
<div class="qnm-page qnm-project-accumulation">
  <h1>Project Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Project ref</th>
      <th>Gross amount</th>
      <th>Priority</th>
      <th>Treaty ref</th>
      <th>Port of loading</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectAccumulation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectAccumulation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectAccumulation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(projectAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectAccumulation.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAccumulation.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAccumulation.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-accumulation.project-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectAccumulation.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAccumulation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAccumulation.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-accumulation.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectAccumulation.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-accumulation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectAccumulation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectAccumulation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectAccumulation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(projectAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:if test="${projectAccumulation.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-accumulation.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(projectAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectAccumulation.projectRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAccumulation.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(projectAccumulation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${projectAccumulation.accumulationNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectAccumulation.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-accumulation.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectAccumulation.ratePct == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAccumulation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAccumulation.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-accumulation.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(projectAccumulation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectAccumulation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectAccumulation.accumulationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(projectAccumulation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${projectAccumulation.accumulationNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAccumulation.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-accumulation.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectAccumulation.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAccumulation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAccumulation.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-accumulation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectAccumulation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-accumulation.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
