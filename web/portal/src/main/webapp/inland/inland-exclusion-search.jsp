<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-exclusion-search: inland exclusion when the vessel changes flag --%>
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
  <c:choose>
    <c:when test="${inlandExclusion.inlandRef == 'A'}">
      <span class="badge badge-ok">New</span>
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
  <c:choose>
    <c:when test="${inlandExclusion.brokerRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandExclusion.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandExclusion.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(inlandExclusion.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${inlandExclusion.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExclusion.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExclusion.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExclusion.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExclusion.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.surveyor-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
