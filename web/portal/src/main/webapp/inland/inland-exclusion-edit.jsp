<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-exclusion-edit: inland exclusion for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Exclusion" />
</jsp:include>
<div class="qnm-page qnm-inland-exclusion">
  <h1>Inland Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Inland ref</th>
      <th>Surveyor ref</th>
      <th>Priority</th>
      <th>Currency code</th>
      <th>Status code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(inlandExclusion.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${inlandExclusion.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(inlandExclusion.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${inlandExclusion.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandExclusion.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${inlandExclusion.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExclusion.countryCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(inlandExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${inlandExclusion.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExclusion.inlandRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExclusion.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandExclusion.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandExclusion.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(inlandExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${inlandExclusion.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandExclusion.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandExclusion.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExclusion.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExclusion.exclusionNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandExclusion.exclusionNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
