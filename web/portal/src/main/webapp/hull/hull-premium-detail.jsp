<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-premium-detail: hull premium when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Premium" />
</jsp:include>
<div class="qnm-page qnm-hull-premium">
  <h1>Hull Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Hull ref</th>
      <th>Surveyor ref</th>
      <th>Contact email</th>
      <th>Remarks</th>
      <th>Status code</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullPremium.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-premium.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-premium.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-premium.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-premium.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-premium.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(hullPremium.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${hullPremium.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-premium.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullPremium.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullPremium.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullPremium.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-premium.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-premium.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-premium.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullPremium.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${hullPremium.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-premium.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullPremium.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-premium.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
