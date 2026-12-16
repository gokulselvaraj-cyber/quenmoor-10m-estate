<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-insured-edit: marine insured so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Insured" />
</jsp:include>
<div class="qnm-page qnm-marine-insured">
  <h1>Marine Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Contact email</th>
      <th>Rate pct</th>
      <th>Treaty ref</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineInsured.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marineInsured.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${marineInsured.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-insured.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-insured.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineInsured.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineInsured.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-insured.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-insured.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(marineInsured.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${marineInsured.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-insured.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineInsured.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineInsured.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineInsured.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-insured.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-insured.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-insured.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineInsured.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInsured.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineInsured.portOfLoading == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineInsured.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineInsured.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-insured.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-insured.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineInsured.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-insured.sum-insured.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
