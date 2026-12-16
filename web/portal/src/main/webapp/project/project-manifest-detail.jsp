<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-manifest-detail: project manifest after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Manifest" />
</jsp:include>
<div class="qnm-page qnm-project-manifest">
  <h1>Project Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Project ref</th>
      <th>Insured name</th>
      <th>Surveyor ref</th>
      <th>Tax amount</th>
      <th>Voyage ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectManifest.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-manifest.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectManifest.projectRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectManifest.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(projectManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${projectManifest.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-manifest.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectManifest.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-manifest.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectManifest.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectManifest.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-manifest.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(projectManifest.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectManifest.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectManifest.surveyorRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectManifest.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectManifest.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectManifest.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectManifest.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(projectManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${projectManifest.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectManifest.projectRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-manifest.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectManifest.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${projectManifest.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectManifest.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectManifest.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectManifest.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-manifest.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(projectManifest.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${projectManifest.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-manifest.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectManifest.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${projectManifest.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-manifest.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectManifest.manifestNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectManifest.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-manifest.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
